      * ==================================================================
      * COPYBOOK : JOUM050Q - EMEA1MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM050Q.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(12).
           05  JOUM-REMARKS               PIC X(120).
           05  JOUM-LIEN-FLAG             PIC X.
           05  JOUM-UPDATED-TS            PIC X(26).
           05  JOUM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUM-EXPIRY-DATE           PIC 9(8).
           05  JOUM-EXPIRY-DATE-R REDEFINES JOUM-EXPIRY-DATE.
               10  JOUM-YYYY  PIC 9(4).
               10  JOUM-MM    PIC 99.
               10  JOUM-DD    PIC 99.
           05  JOUM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUM-PRIORITY              PIC S9(9) COMP.
           05  JOUM-PORT-OF-LOADING       PIC X(5).
           05  JOUM-QUANTITY              PIC S9(9) COMP.
           05  JOUM-FILLER          PIC X(18).
