      * ==================================================================
      * COPYBOOK : CESH01ZJ - AMER HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH01ZJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(12).
           05  CESH-COUNTRY-CODE          PIC X(2).
           05  CESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESH-UPDATED-TS            PIC X(26).
           05  CESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESH-CONTACT-EMAIL         PIC X(80).
           05  CESH-APPROVED-FLAG         PIC X.
           05  CESH-SURVEYOR-REF          PIC X(12).
           05  CESH-EFFECTIVE-DATE        PIC 9(8).
           05  CESH-EFFECTIVE-DATE-R REDEFINES CESH-EFFECTIVE-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESH-BROKER-REF            PIC X(14).
           05  CESH-FILLER          PIC X(23).
