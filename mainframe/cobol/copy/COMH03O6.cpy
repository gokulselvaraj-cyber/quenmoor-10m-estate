      * ==================================================================
      * COPYBOOK : COMH03O6 - GULF HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH03O6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(10).
           05  COMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMH-PORT-OF-DISCHARGE     PIC X(5).
           05  COMH-CREATED-BY            PIC X(12).
           05  COMH-TREATY-REF            PIC X(12).
           05  COMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-CARGO-CLASS           PIC X(4).
           05  COMH-LINE-COUNT            PIC S9(9) COMP.
           05  COMH-INSURED-NAME          PIC X(60).
           05  COMH-BROKER-REF            PIC X(14).
           05  COMH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-EXPIRY-DATE           PIC 9(8).
           05  COMH-EXPIRY-DATE-R REDEFINES COMH-EXPIRY-DATE.
               10  COMH-YYYY  PIC 9(4).
               10  COMH-MM    PIC 99.
               10  COMH-DD    PIC 99.
           05  COMH-FILLER          PIC X(22).
