      * ==================================================================
      * COPYBOOK : VOYO05IO - EMEA1OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO05IO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(16).
           05  VOYO-APPROVED-FLAG         PIC X.
           05  VOYO-BROKER-REF            PIC X(14).
           05  VOYO-SURVEYOR-REF          PIC X(12).
           05  VOYO-CANCELLED-FLAG        PIC X.
           05  VOYO-VOYAGE-REF            PIC X(16).
           05  VOYO-CURRENCY-CODE         PIC X(3).
           05  VOYO-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYO-UPDATED-TS            PIC X(26).
           05  VOYO-LINE-COUNT            PIC S9(9) COMP.
           05  VOYO-REMARKS               PIC X(120).
           05  VOYO-PERIL-CODE            PIC X(4).
           05  VOYO-COUNTRY-CODE          PIC X(2).
           05  VOYO-FILLER          PIC X(16).
