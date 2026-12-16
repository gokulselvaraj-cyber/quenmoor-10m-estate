      * ==================================================================
      * COPYBOOK : SALR05IX - EMEA1REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR05IX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(12).
           05  SALR-INSURED-NAME          PIC X(60).
           05  SALR-STATUS-CODE           PIC X(3).
           05  SALR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALR-REMARKS               PIC X(120).
           05  SALR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALR-CONTACT-EMAIL         PIC X(80).
           05  SALR-SURVEYOR-REF          PIC X(12).
           05  SALR-COUNTRY-CODE          PIC X(2).
           05  SALR-LINE-COUNT            PIC S9(9) COMP.
           05  SALR-FILLER          PIC X(25).
