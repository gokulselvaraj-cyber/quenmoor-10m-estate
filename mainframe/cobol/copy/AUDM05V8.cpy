      * ==================================================================
      * COPYBOOK : AUDM05V8 - APAC1MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM05V8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(16).
           05  AUDM-BROKER-REF            PIC X(14).
           05  AUDM-QUANTITY              PIC S9(9) COMP.
           05  AUDM-TREATY-REF            PIC X(12).
           05  AUDM-CREATED-BY            PIC X(12).
           05  AUDM-COUNTRY-CODE          PIC X(2).
           05  AUDM-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDM-CURRENCY-CODE         PIC X(3).
           05  AUDM-CANCELLED-FLAG        PIC X.
           05  AUDM-UPDATED-TS            PIC X(26).
           05  AUDM-VESSEL-NAME           PIC X(40).
           05  AUDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDM-FILLER          PIC X(36).
