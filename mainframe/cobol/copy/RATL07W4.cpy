      * ==================================================================
      * COPYBOOK : RATL07W4 - GULF1LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL07W4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-QUANTITY              PIC S9(9) COMP.
           05  RATL-CONTACT-EMAIL         PIC X(80).
           05  RATL-CREATED-BY            PIC X(12).
           05  RATL-LIEN-FLAG             PIC X.
           05  RATL-PORT-OF-LOADING       PIC X(5).
           05  RATL-INSURED-NAME          PIC X(60).
           05  RATL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-VOYAGE-REF            PIC X(16).
           05  RATL-TREATY-REF            PIC X(12).
           05  RATL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATL-CREATED-TS            PIC X(26).
           05  RATL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATL-FILLER          PIC X(20).
