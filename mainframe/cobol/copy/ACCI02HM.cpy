      * ==================================================================
      * COPYBOOK : ACCI02HM - NORDIC INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI02HM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-PRIORITY              PIC S9(9) COMP.
           05  ACCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCI-APPROVED-FLAG         PIC X.
           05  ACCI-VOYAGE-REF            PIC X(16).
           05  ACCI-REMARKS               PIC X(120).
           05  ACCI-COUNTRY-CODE          PIC X(2).
           05  ACCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCI-PERIL-CODE            PIC X(4).
           05  ACCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCI-FILLER          PIC X(26).
