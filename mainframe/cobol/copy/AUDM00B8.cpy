      * ==================================================================
      * COPYBOOK : AUDM00B8 - MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM00B8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(10).
           05  AUDM-VESSEL-NAME           PIC X(40).
           05  AUDM-PORT-OF-LOADING       PIC X(5).
           05  AUDM-BROKER-REF            PIC X(14).
           05  AUDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDM-PRIORITY              PIC S9(9) COMP.
           05  AUDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDM-SETTLEMENT-DATE       PIC 9(8).
           05  AUDM-SETTLEMENT-DATE-R REDEFINES AUDM-SETTLEMENT-DATE.
               10  AUDM-YYYY  PIC 9(4).
               10  AUDM-MM    PIC 99.
               10  AUDM-DD    PIC 99.
           05  AUDM-VOYAGE-REF            PIC X(16).
           05  AUDM-EXPIRY-DATE           PIC 9(8).
           05  AUDM-EXPIRY-DATE-R REDEFINES AUDM-EXPIRY-DATE.
               10  AUDM-YYYY  PIC 9(4).
               10  AUDM-MM    PIC 99.
               10  AUDM-DD    PIC 99.
           05  AUDM-STATUS-CODE           PIC X(3).
           05  AUDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDM-FILLER          PIC X(36).
