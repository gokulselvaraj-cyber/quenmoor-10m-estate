      * ==================================================================
      * COPYBOOK : WARI03JZ - GULF INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI03JZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(12).
           05  WARI-CONTACT-EMAIL         PIC X(80).
           05  WARI-CREATED-TS            PIC X(26).
           05  WARI-CURRENCY-CODE         PIC X(3).
           05  WARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARI-EFFECTIVE-DATE        PIC 9(8).
           05  WARI-EFFECTIVE-DATE-R REDEFINES WARI-EFFECTIVE-DATE.
               10  WARI-YYYY  PIC 9(4).
               10  WARI-MM    PIC 99.
               10  WARI-DD    PIC 99.
           05  WARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARI-APPROVED-FLAG         PIC X.
           05  WARI-REMARKS               PIC X(120).
           05  WARI-SURVEYOR-REF          PIC X(12).
           05  WARI-CREATED-BY            PIC X(12).
           05  WARI-TREATY-REF            PIC X(12).
           05  WARI-FILLER          PIC X(39).
