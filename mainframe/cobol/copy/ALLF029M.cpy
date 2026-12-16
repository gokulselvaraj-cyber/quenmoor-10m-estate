      * ==================================================================
      * COPYBOOK : ALLF029M - NORDIC FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF029M.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(12).
           05  ALLF-REMARKS               PIC X(120).
           05  ALLF-BROKER-REF            PIC X(14).
           05  ALLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLF-EXPIRY-DATE           PIC 9(8).
           05  ALLF-EXPIRY-DATE-R REDEFINES ALLF-EXPIRY-DATE.
               10  ALLF-YYYY  PIC 9(4).
               10  ALLF-MM    PIC 99.
               10  ALLF-DD    PIC 99.
           05  ALLF-SURVEYOR-REF          PIC X(12).
           05  ALLF-VESSEL-NAME           PIC X(40).
           05  ALLF-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLF-CARGO-CLASS           PIC X(4).
           05  ALLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLF-PRIORITY              PIC S9(9) COMP.
           05  ALLF-COUNTRY-CODE          PIC X(2).
           05  ALLF-UPDATED-TS            PIC X(26).
           05  ALLF-FILLER          PIC X(26).
