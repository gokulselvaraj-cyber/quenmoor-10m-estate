      * ==================================================================
      * COPYBOOK : RESI06HV - AMER1INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI06HV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(16).
           05  RESI-APPROVED-FLAG         PIC X.
           05  RESI-COUNTRY-CODE          PIC X(2).
           05  RESI-CONTACT-EMAIL         PIC X(80).
           05  RESI-BROKER-REF            PIC X(14).
           05  RESI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-EXPIRY-DATE           PIC 9(8).
           05  RESI-EXPIRY-DATE-R REDEFINES RESI-EXPIRY-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-PERIL-CODE            PIC X(4).
           05  RESI-FILLER          PIC X(35).
