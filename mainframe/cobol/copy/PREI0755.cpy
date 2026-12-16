      * ==================================================================
      * COPYBOOK : PREI0755 - NORDIC1INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI0755.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(12).
           05  PREI-PERIL-CODE            PIC X(4).
           05  PREI-REMARKS               PIC X(120).
           05  PREI-STATUS-CODE           PIC X(3).
           05  PREI-QUANTITY              PIC S9(9) COMP.
           05  PREI-COUNTRY-CODE          PIC X(2).
           05  PREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREI-PRIORITY              PIC S9(9) COMP.
           05  PREI-TREATY-REF            PIC X(12).
           05  PREI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREI-CANCELLED-FLAG        PIC X.
           05  PREI-FILLER          PIC X(33).
