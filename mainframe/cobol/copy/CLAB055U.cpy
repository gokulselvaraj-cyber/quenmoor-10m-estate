      * ==================================================================
      * COPYBOOK : CLAB055U - EMEA1BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB055U.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(10).
           05  CLAB-COUNTRY-CODE          PIC X(2).
           05  CLAB-UPDATED-TS            PIC X(26).
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-CARGO-CLASS           PIC X(4).
           05  CLAB-VOYAGE-REF            PIC X(16).
           05  CLAB-CREATED-TS            PIC X(26).
           05  CLAB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAB-TREATY-REF            PIC X(12).
           05  CLAB-CANCELLED-FLAG        PIC X.
           05  CLAB-APPROVED-FLAG         PIC X.
           05  CLAB-FILLER          PIC X(34).
