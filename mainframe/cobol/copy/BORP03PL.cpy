      * ==================================================================
      * COPYBOOK : BORP03PL - GULF PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP03PL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(10).
           05  BORP-EFFECTIVE-DATE        PIC 9(8).
           05  BORP-EFFECTIVE-DATE-R REDEFINES BORP-EFFECTIVE-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-CURRENCY-CODE         PIC X(3).
           05  BORP-BROKER-REF            PIC X(14).
           05  BORP-VESSEL-NAME           PIC X(40).
           05  BORP-COUNTRY-CODE          PIC X(2).
           05  BORP-TREATY-REF            PIC X(12).
           05  BORP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORP-PRIORITY              PIC S9(9) COMP.
           05  BORP-CANCELLED-FLAG        PIC X.
           05  BORP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-FILLER          PIC X(25).
