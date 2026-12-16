      * ==================================================================
      * COPYBOOK : SALM044X - BALTIC MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM044X.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(10).
           05  SALM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALM-CARGO-CLASS           PIC X(4).
           05  SALM-STATUS-CODE           PIC X(3).
           05  SALM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALM-CURRENCY-CODE         PIC X(3).
           05  SALM-QUANTITY              PIC S9(9) COMP.
           05  SALM-CONTACT-EMAIL         PIC X(80).
           05  SALM-VESSEL-NAME           PIC X(40).
           05  SALM-PORT-OF-LOADING       PIC X(5).
           05  SALM-LINE-COUNT            PIC S9(9) COMP.
           05  SALM-FILLER          PIC X(25).
