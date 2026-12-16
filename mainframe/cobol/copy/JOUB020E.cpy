      * ==================================================================
      * COPYBOOK : JOUB020E - AMER BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB020E.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-UPDATED-TS            PIC X(26).
           05  JOUB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUB-CONTACT-EMAIL         PIC X(80).
           05  JOUB-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUB-SURVEYOR-REF          PIC X(12).
           05  JOUB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUB-FILLER          PIC X(30).
