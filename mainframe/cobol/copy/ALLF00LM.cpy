      * ==================================================================
      * COPYBOOK : ALLF00LM - EMEA FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF00LM.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(12).
           05  ALLF-CREATED-BY            PIC X(12).
           05  ALLF-CARGO-CLASS           PIC X(4).
           05  ALLF-VOYAGE-REF            PIC X(16).
           05  ALLF-UPDATED-TS            PIC X(26).
           05  ALLF-PRIORITY              PIC S9(9) COMP.
           05  ALLF-BROKER-REF            PIC X(14).
           05  ALLF-CREATED-TS            PIC X(26).
           05  ALLF-FILLER          PIC X(26).
