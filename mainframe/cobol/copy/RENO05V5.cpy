      * ==================================================================
      * COPYBOOK : RENO05V5 - APAC1OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO05V5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(10).
           05  RENO-APPROVED-FLAG         PIC X.
           05  RENO-REMARKS               PIC X(120).
           05  RENO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENO-CREATED-BY            PIC X(12).
           05  RENO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENO-QUANTITY              PIC S9(9) COMP.
           05  RENO-TREATY-REF            PIC X(12).
           05  RENO-VOYAGE-REF            PIC X(16).
           05  RENO-EXPIRY-DATE           PIC 9(8).
           05  RENO-EXPIRY-DATE-R REDEFINES RENO-EXPIRY-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-SURVEYOR-REF          PIC X(12).
           05  RENO-VESSEL-NAME           PIC X(40).
           05  RENO-FILLER          PIC X(33).
