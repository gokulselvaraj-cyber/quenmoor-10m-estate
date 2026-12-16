      * ==================================================================
      * COPYBOOK : RETR06PK - NORDIC1REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR06PK.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(10).
           05  RETR-QUANTITY              PIC S9(9) COMP.
           05  RETR-VESSEL-NAME           PIC X(40).
           05  RETR-COUNTRY-CODE          PIC X(2).
           05  RETR-STATUS-CODE           PIC X(3).
           05  RETR-INSURED-NAME          PIC X(60).
           05  RETR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETR-CURRENCY-CODE         PIC X(3).
           05  RETR-APPROVED-FLAG         PIC X.
           05  RETR-FILLER          PIC X(24).
