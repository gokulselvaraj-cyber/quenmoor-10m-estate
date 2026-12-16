      * ==================================================================
      * COPYBOOK : VESH06OD - NORDIC1HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH06OD.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(16).
           05  VESH-VESSEL-NAME           PIC X(40).
           05  VESH-APPROVED-FLAG         PIC X.
           05  VESH-PRIORITY              PIC S9(9) COMP.
           05  VESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESH-EXPIRY-DATE           PIC 9(8).
           05  VESH-EXPIRY-DATE-R REDEFINES VESH-EXPIRY-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-COUNTRY-CODE          PIC X(2).
           05  VESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESH-FILLER          PIC X(29).
