      * ==================================================================
      * COPYBOOK : LIMC0762 - NORDIC1CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC0762.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(10).
           05  LIMC-PERIL-CODE            PIC X(4).
           05  LIMC-VOYAGE-REF            PIC X(16).
           05  LIMC-REMARKS               PIC X(120).
           05  LIMC-BROKER-REF            PIC X(14).
           05  LIMC-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMC-INSURED-NAME          PIC X(60).
           05  LIMC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMC-CANCELLED-FLAG        PIC X.
           05  LIMC-PRIORITY              PIC S9(9) COMP.
           05  LIMC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMC-FILLER          PIC X(18).
