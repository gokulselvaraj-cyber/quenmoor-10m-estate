      * ==================================================================
      * COPYBOOK : POLI06T0 - NORDIC1INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI06T0.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(16).
           05  POLI-LINE-COUNT            PIC S9(9) COMP.
           05  POLI-CANCELLED-FLAG        PIC X.
           05  POLI-EFFECTIVE-DATE        PIC 9(8).
           05  POLI-EFFECTIVE-DATE-R REDEFINES POLI-EFFECTIVE-DATE.
               10  POLI-YYYY  PIC 9(4).
               10  POLI-MM    PIC 99.
               10  POLI-DD    PIC 99.
           05  POLI-TREATY-REF            PIC X(12).
           05  POLI-PORT-OF-DISCHARGE     PIC X(5).
           05  POLI-VESSEL-NAME           PIC X(40).
           05  POLI-UPDATED-TS            PIC X(26).
           05  POLI-LIEN-FLAG             PIC X.
           05  POLI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLI-CREATED-TS            PIC X(26).
           05  POLI-CARGO-CLASS           PIC X(4).
           05  POLI-FILLER          PIC X(28).
