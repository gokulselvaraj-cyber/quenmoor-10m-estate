      * ==================================================================
      * COPYBOOK : QUOM0142 - APAC MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM0142.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(10).
           05  QUOM-UPDATED-TS            PIC X(26).
           05  QUOM-TREATY-REF            PIC X(12).
           05  QUOM-APPROVED-FLAG         PIC X.
           05  QUOM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOM-PRIORITY              PIC S9(9) COMP.
           05  QUOM-COUNTRY-CODE          PIC X(2).
           05  QUOM-VOYAGE-REF            PIC X(16).
           05  QUOM-PERIL-CODE            PIC X(4).
           05  QUOM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOM-FILLER          PIC X(18).
