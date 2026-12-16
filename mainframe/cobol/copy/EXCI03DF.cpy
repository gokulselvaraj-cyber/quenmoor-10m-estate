      * ==================================================================
      * COPYBOOK : EXCI03DF - GULF INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI03DF.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-CARGO-CLASS           PIC X(4).
           05  EXCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCI-VOYAGE-REF            PIC X(16).
           05  EXCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCI-CURRENCY-CODE         PIC X(3).
           05  EXCI-PORT-OF-LOADING       PIC X(5).
           05  EXCI-LINE-COUNT            PIC S9(9) COMP.
           05  EXCI-CONTACT-EMAIL         PIC X(80).
           05  EXCI-FILLER          PIC X(19).
