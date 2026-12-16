      * ==================================================================
      * COPYBOOK : EXCM013R - EMEA MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM013R.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCM-UPDATED-TS            PIC X(26).
           05  EXCM-QUANTITY              PIC S9(9) COMP.
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-STATUS-CODE           PIC X(3).
           05  EXCM-FILLER          PIC X(31).
