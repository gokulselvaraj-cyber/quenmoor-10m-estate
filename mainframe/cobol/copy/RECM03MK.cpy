      * ==================================================================
      * COPYBOOK : RECM03MK - GULF MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM03MK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(12).
           05  RECM-QUANTITY              PIC S9(9) COMP.
           05  RECM-PERIL-CODE            PIC X(4).
           05  RECM-VESSEL-NAME           PIC X(40).
           05  RECM-EFFECTIVE-DATE        PIC 9(8).
           05  RECM-EFFECTIVE-DATE-R REDEFINES RECM-EFFECTIVE-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-CONTACT-EMAIL         PIC X(80).
           05  RECM-CANCELLED-FLAG        PIC X.
           05  RECM-STATUS-CODE           PIC X(3).
           05  RECM-VOYAGE-REF            PIC X(16).
           05  RECM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECM-INSURED-NAME          PIC X(60).
           05  RECM-FILLER          PIC X(36).
