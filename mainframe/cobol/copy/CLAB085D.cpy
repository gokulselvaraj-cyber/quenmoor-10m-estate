      * ==================================================================
      * COPYBOOK : CLAB085D - GULF1BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB085D.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(12).
           05  CLAB-SURVEYOR-REF          PIC X(12).
           05  CLAB-INSURED-NAME          PIC X(60).
           05  CLAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAB-PERIL-CODE            PIC X(4).
           05  CLAB-CREATED-TS            PIC X(26).
           05  CLAB-CONTACT-EMAIL         PIC X(80).
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-VOYAGE-REF            PIC X(16).
           05  CLAB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAB-FILLER          PIC X(17).
