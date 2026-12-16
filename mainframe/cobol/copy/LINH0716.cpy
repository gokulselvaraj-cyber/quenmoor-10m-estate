      * ==================================================================
      * COPYBOOK : LINH0716 - NORDIC1HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH0716.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(12).
           05  LINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINH-BROKER-REF            PIC X(14).
           05  LINH-LINE-COUNT            PIC S9(9) COMP.
           05  LINH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINH-CARGO-CLASS           PIC X(4).
           05  LINH-CONTACT-EMAIL         PIC X(80).
           05  LINH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINH-VESSEL-NAME           PIC X(40).
           05  LINH-INSURED-NAME          PIC X(60).
           05  LINH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINH-FILLER          PIC X(34).
