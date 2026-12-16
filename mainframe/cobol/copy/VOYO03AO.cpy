      * ==================================================================
      * COPYBOOK : VOYO03AO - IBERIA OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO03AO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(12).
           05  VOYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYO-UPDATED-TS            PIC X(26).
           05  VOYO-REMARKS               PIC X(120).
           05  VOYO-EFFECTIVE-DATE        PIC 9(8).
           05  VOYO-EFFECTIVE-DATE-R REDEFINES VOYO-EFFECTIVE-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-TREATY-REF            PIC X(12).
           05  VOYO-CANCELLED-FLAG        PIC X.
           05  VOYO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYO-FILLER          PIC X(16).
