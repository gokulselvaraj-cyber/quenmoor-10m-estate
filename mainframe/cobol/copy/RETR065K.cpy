      * ==================================================================
      * COPYBOOK : RETR065K - AMER1REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR065K.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(10).
           05  RETR-TREATY-REF            PIC X(12).
           05  RETR-LINE-COUNT            PIC S9(9) COMP.
           05  RETR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETR-QUANTITY              PIC S9(9) COMP.
           05  RETR-BROKER-REF            PIC X(14).
           05  RETR-CREATED-BY            PIC X(12).
           05  RETR-INSURED-NAME          PIC X(60).
           05  RETR-VOYAGE-REF            PIC X(16).
           05  RETR-PORT-OF-DISCHARGE     PIC X(5).
           05  RETR-APPROVED-FLAG         PIC X.
           05  RETR-CARGO-CLASS           PIC X(4).
           05  RETR-FILLER          PIC X(24).
