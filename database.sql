/*
   ============================================
   SUPPRESSION OPTIONNELLE (NON EXECUTEE)
   ============================================
   Cette section est commentee car elle DETRUIT LES DONNEES.
   A utiliser uniquement si vous souhaitez recrer la base proprement.
*/
-- DROP TABLE COURS CASCADE CONSTRAINTS;
-- DROP TABLE SALLE CASCADE CONSTRAINTS;
-- DROP SEQUENCE SEQ_COURS;
-- DROP SEQUENCE SEQ_SALLE;

/*
   ============================================
   MPD : tables du projet
   ============================================
*/
CREATE TABLE SALLE (
    ID_SALLE        NUMBER(10)       NOT NULL,
    NOM_SALLE       VARCHAR2(100)    NOT NULL,
    CAPACITE        NUMBER(10)       NOT NULL,
    TYPE_SALLE      VARCHAR2(30)     NOT NULL,
    LOCALISATION    VARCHAR2(100),
    ETAT            VARCHAR2(30)     NOT NULL,
    CONSTRAINT PK_SALLE PRIMARY KEY (ID_SALLE),
    CONSTRAINT CK_SALLE_CAPACITE_POSITIVE CHECK (CAPACITE > 0),
    CONSTRAINT CK_SALLE_TYPE CHECK (TYPE_SALLE IN ('INFORMATIQUE', 'CONFERENCE', 'FORMATION')),
    CONSTRAINT CK_SALLE_ETAT CHECK (ETAT IN ('ACTIVE', 'MAINTENANCE', 'HORS_SERVICE'))
);

CREATE TABLE COURS (
    ID_COURS        NUMBER(10)       NOT NULL,
    INTITULE        VARCHAR2(200)    NOT NULL,
    DOMAINE         VARCHAR2(100)    NOT NULL,
    DATE_DEBUT      DATE             NOT NULL,
    DATE_FIN        DATE             NOT NULL,
    NB_PARTICIPANTS NUMBER(10)       NOT NULL,
    ID_SALLE        NUMBER(10)       NOT NULL,
    CONSTRAINT PK_COURS PRIMARY KEY (ID_COURS),
    CONSTRAINT CK_COURS_PARTICIPANTS_POSITIFS CHECK (NB_PARTICIPANTS > 0),
    CONSTRAINT CK_COURS_DATES CHECK (DATE_FIN > DATE_DEBUT),
    CONSTRAINT FK_COURS_SALLE FOREIGN KEY (ID_SALLE) REFERENCES SALLE (ID_SALLE)
);

/*
   ============================================
   Contraintes supplementaires
   ============================================
*/
-- Les contraintes ci-dessus correspondent exactement aux besoins du code C++ :
-- - CAPACITE > 0 pour les salles
-- - NB_PARTICIPANTS > 0 pour les cours
-- - DATE_FIN > DATE_DEBUT pour les cours
-- - TYPE_SALLE et ETAT suivent les valeurs utilisees par l'interface

/*
   ============================================
   Sequences
   ============================================
*/
CREATE SEQUENCE SEQ_SALLE
    START WITH 1
    INCREMENT BY 1
    NOCACHE
    NOCYCLE;

CREATE SEQUENCE SEQ_COURS
    START WITH 1
    INCREMENT BY 1
    NOCACHE
    NOCYCLE;

-- Les sequences sont utilisees directement par le code C++ via :
-- SEQ_SALLE.NEXTVAL et SEQ_COURS.NEXTVAL
