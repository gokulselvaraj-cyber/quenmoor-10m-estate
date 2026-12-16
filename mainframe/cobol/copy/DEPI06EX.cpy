      * ==================================================================
      * COPYBOOK : DEPI06EX - AMER1INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI06EX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(16).
           05  DEPI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPI-CREATED-BY            PIC X(12).
           05  DEPI-STATUS-CODE           PIC X(3).
           05  DEPI-CONTACT-EMAIL         PIC X(80).
           05  DEPI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPI-LIEN-FLAG             PIC X.
           05  DEPI-CARGO-CLASS           PIC X(4).
           05  DEPI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPI-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPI-FILLER          PIC X(25).
