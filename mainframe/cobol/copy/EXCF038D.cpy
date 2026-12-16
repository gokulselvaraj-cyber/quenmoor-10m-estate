      * ==================================================================
      * COPYBOOK : EXCF038D - IBERIA FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF038D.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-CREATED-TS            PIC X(26).
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-LINE-COUNT            PIC S9(9) COMP.
           05  EXCF-QUANTITY              PIC S9(9) COMP.
           05  EXCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCF-CONTACT-EMAIL         PIC X(80).
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-FILLER          PIC X(29).
