      * ==================================================================
      * COPYBOOK : RETR01PK - AMER REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR01PK.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(16).
           05  RETR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETR-REMARKS               PIC X(120).
           05  RETR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETR-APPROVED-FLAG         PIC X.
           05  RETR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETR-QUANTITY              PIC S9(9) COMP.
           05  RETR-FILLER          PIC X(24).
