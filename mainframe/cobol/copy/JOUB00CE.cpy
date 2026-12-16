      * ==================================================================
      * COPYBOOK : JOUB00CE - BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB00CE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-INSURED-NAME          PIC X(60).
           05  JOUB-TREATY-REF            PIC X(12).
           05  JOUB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUB-LIEN-FLAG             PIC X.
           05  JOUB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUB-CURRENCY-CODE         PIC X(3).
           05  JOUB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUB-CANCELLED-FLAG        PIC X.
           05  JOUB-FILLER          PIC X(30).
