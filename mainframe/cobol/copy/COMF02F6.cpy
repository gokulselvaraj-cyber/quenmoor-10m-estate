      * ==================================================================
      * COPYBOOK : COMF02F6 - NORDIC FLEET COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMF02F6.
           05  COMF-REC-TYPE        PIC X(2).
           05  COMF-COMMISSION-NO         PIC X(12).
           05  COMF-FLEET-REF             PIC X(16).
           05  COMF-VESSEL-NAME           PIC X(40).
           05  COMF-CREATED-TS            PIC X(26).
           05  COMF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMF-BROKER-REF            PIC X(14).
           05  COMF-STATUS-CODE           PIC X(3).
           05  COMF-COUNTRY-CODE          PIC X(2).
           05  COMF-EFFECTIVE-DATE        PIC 9(8).
           05  COMF-EFFECTIVE-DATE-R REDEFINES COMF-EFFECTIVE-DATE.
               10  COMF-YYYY  PIC 9(4).
               10  COMF-MM    PIC 99.
               10  COMF-DD    PIC 99.
           05  COMF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMF-FILLER          PIC X(34).
