      * ==================================================================
      * COPYBOOK : INCI018D - APAC INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI018D.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(12).
           05  INCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCI-LINE-COUNT            PIC S9(9) COMP.
           05  INCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCI-CURRENCY-CODE         PIC X(3).
           05  INCI-REMARKS               PIC X(120).
           05  INCI-CREATED-TS            PIC X(26).
           05  INCI-PORT-OF-LOADING       PIC X(5).
           05  INCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCI-CARGO-CLASS           PIC X(4).
           05  INCI-STATUS-CODE           PIC X(3).
           05  INCI-TREATY-REF            PIC X(12).
           05  INCI-FILLER          PIC X(29).
