      * ==================================================================
      * COPYBOOK : VESH01OD - AMER HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH01OD.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(12).
           05  VESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESH-CONTACT-EMAIL         PIC X(80).
           05  VESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESH-BROKER-REF            PIC X(14).
           05  VESH-REMARKS               PIC X(120).
           05  VESH-CANCELLED-FLAG        PIC X.
           05  VESH-APPROVED-FLAG         PIC X.
           05  VESH-CREATED-BY            PIC X(12).
           05  VESH-SETTLEMENT-DATE       PIC 9(8).
           05  VESH-SETTLEMENT-DATE-R REDEFINES VESH-SETTLEMENT-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-CURRENCY-CODE         PIC X(3).
           05  VESH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESH-INSURED-NAME          PIC X(60).
           05  VESH-FILLER          PIC X(29).
