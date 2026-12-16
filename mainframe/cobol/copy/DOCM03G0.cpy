      * ==================================================================
      * COPYBOOK : DOCM03G0 - GULF MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM03G0.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(16).
           05  DOCM-SETTLEMENT-DATE       PIC 9(8).
           05  DOCM-SETTLEMENT-DATE-R REDEFINES DOCM-SETTLEMENT-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-SURVEYOR-REF          PIC X(12).
           05  DOCM-LINE-COUNT            PIC S9(9) COMP.
           05  DOCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCM-PRIORITY              PIC S9(9) COMP.
           05  DOCM-QUANTITY              PIC S9(9) COMP.
           05  DOCM-TREATY-REF            PIC X(12).
           05  DOCM-COUNTRY-CODE          PIC X(2).
           05  DOCM-VOYAGE-REF            PIC X(16).
           05  DOCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCM-VESSEL-NAME           PIC X(40).
           05  DOCM-INSURED-NAME          PIC X(60).
           05  DOCM-FILLER          PIC X(16).
