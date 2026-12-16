      * ==================================================================
      * COPYBOOK : EXCM01NR - APAC MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM01NR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-EFFECTIVE-DATE        PIC 9(8).
           05  EXCM-EFFECTIVE-DATE-R REDEFINES EXCM-EFFECTIVE-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-FILLER          PIC X(31).
