      * ==================================================================
      * COPYBOOK : SLIO01ZH - AMER OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO01ZH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(12).
           05  SLIO-LINE-COUNT            PIC S9(9) COMP.
           05  SLIO-TREATY-REF            PIC X(12).
           05  SLIO-CARGO-CLASS           PIC X(4).
           05  SLIO-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIO-CREATED-TS            PIC X(26).
           05  SLIO-APPROVED-FLAG         PIC X.
           05  SLIO-REMARKS               PIC X(120).
           05  SLIO-VESSEL-NAME           PIC X(40).
           05  SLIO-CREATED-BY            PIC X(12).
           05  SLIO-BROKER-REF            PIC X(14).
           05  SLIO-SETTLEMENT-DATE       PIC 9(8).
           05  SLIO-SETTLEMENT-DATE-R REDEFINES SLIO-SETTLEMENT-DATE.
               10  SLIO-YYYY  PIC 9(4).
               10  SLIO-MM    PIC 99.
               10  SLIO-DD    PIC 99.
           05  SLIO-LIEN-FLAG             PIC X.
           05  SLIO-FILLER          PIC X(21).
