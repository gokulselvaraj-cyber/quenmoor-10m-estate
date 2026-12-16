      * ==================================================================
      * COPYBOOK : EXCM03Z1 - BALTIC MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM03Z1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-BROKER-REF            PIC X(14).
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-CREATED-TS            PIC X(26).
           05  EXCM-EFFECTIVE-DATE        PIC 9(8).
           05  EXCM-EFFECTIVE-DATE-R REDEFINES EXCM-EFFECTIVE-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-QUANTITY              PIC S9(9) COMP.
           05  EXCM-FILLER          PIC X(29).
