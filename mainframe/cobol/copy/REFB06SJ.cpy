      * ==================================================================
      * COPYBOOK : REFB06SJ - NORDIC1BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB06SJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(10).
           05  REFB-COUNTRY-CODE          PIC X(2).
           05  REFB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFB-SURVEYOR-REF          PIC X(12).
           05  REFB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFB-CURRENCY-CODE         PIC X(3).
           05  REFB-INSURED-NAME          PIC X(60).
           05  REFB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFB-REMARKS               PIC X(120).
           05  REFB-LINE-COUNT            PIC S9(9) COMP.
           05  REFB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFB-QUANTITY              PIC S9(9) COMP.
           05  REFB-FILLER          PIC X(35).
