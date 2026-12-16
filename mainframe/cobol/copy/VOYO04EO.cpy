      * ==================================================================
      * COPYBOOK : VOYO04EO - BALTIC OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO04EO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(12).
           05  VOYO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-CARGO-CLASS           PIC X(4).
           05  VOYO-SURVEYOR-REF          PIC X(12).
           05  VOYO-COUNTRY-CODE          PIC X(2).
           05  VOYO-UPDATED-TS            PIC X(26).
           05  VOYO-PORT-OF-LOADING       PIC X(5).
           05  VOYO-VOYAGE-REF            PIC X(16).
           05  VOYO-CANCELLED-FLAG        PIC X.
           05  VOYO-FILLER          PIC X(16).
