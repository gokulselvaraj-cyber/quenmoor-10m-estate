      * ==================================================================
      * COPYBOOK : RETR03DK - GULF REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR03DK.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(10).
           05  RETR-BROKER-REF            PIC X(14).
           05  RETR-TREATY-REF            PIC X(12).
           05  RETR-STATUS-CODE           PIC X(3).
           05  RETR-QUANTITY              PIC S9(9) COMP.
           05  RETR-APPROVED-FLAG         PIC X.
           05  RETR-CREATED-TS            PIC X(26).
           05  RETR-CARGO-CLASS           PIC X(4).
           05  RETR-SURVEYOR-REF          PIC X(12).
           05  RETR-LINE-COUNT            PIC S9(9) COMP.
           05  RETR-CANCELLED-FLAG        PIC X.
           05  RETR-FILLER          PIC X(24).
