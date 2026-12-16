      * ==================================================================
      * COPYBOOK : LINH07L6 - IBERIA1HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH07L6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(10).
           05  LINH-VOYAGE-REF            PIC X(16).
           05  LINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINH-QUANTITY              PIC S9(9) COMP.
           05  LINH-VESSEL-NAME           PIC X(40).
           05  LINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINH-PRIORITY              PIC S9(9) COMP.
           05  LINH-LIEN-FLAG             PIC X.
           05  LINH-CONTACT-EMAIL         PIC X(80).
           05  LINH-FILLER          PIC X(34).
