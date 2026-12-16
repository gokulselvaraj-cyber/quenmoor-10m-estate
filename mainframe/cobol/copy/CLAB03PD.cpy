      * ==================================================================
      * COPYBOOK : CLAB03PD - GULF BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB03PD.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(16).
           05  CLAB-UPDATED-TS            PIC X(26).
           05  CLAB-LINE-COUNT            PIC S9(9) COMP.
           05  CLAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAB-VOYAGE-REF            PIC X(16).
           05  CLAB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAB-CREATED-BY            PIC X(12).
           05  CLAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAB-COUNTRY-CODE          PIC X(2).
           05  CLAB-TREATY-REF            PIC X(12).
           05  CLAB-FILLER          PIC X(17).
