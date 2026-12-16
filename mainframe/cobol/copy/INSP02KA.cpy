      * ==================================================================
      * COPYBOOK : INSP02KA - NORDIC PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP02KA.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSP-QUANTITY              PIC S9(9) COMP.
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-CREATED-TS            PIC X(26).
           05  INSP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-FILLER          PIC X(26).
