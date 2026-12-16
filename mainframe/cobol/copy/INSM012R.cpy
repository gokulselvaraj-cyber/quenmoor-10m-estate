      * ==================================================================
      * COPYBOOK : INSM012R - EMEA MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM012R.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-PORT-OF-DISCHARGE     PIC X(5).
           05  INSM-CREATED-TS            PIC X(26).
           05  INSM-CREATED-BY            PIC X(12).
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-STATUS-CODE           PIC X(3).
           05  INSM-PRIORITY              PIC S9(9) COMP.
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-FILLER          PIC X(19).
