      * ==================================================================
      * COPYBOOK : SLIS05JT - EMEA1STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS05JT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(10).
           05  SLIS-QUANTITY              PIC S9(9) COMP.
           05  SLIS-CREATED-BY            PIC X(12).
           05  SLIS-CANCELLED-FLAG        PIC X.
           05  SLIS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIS-PORT-OF-LOADING       PIC X(5).
           05  SLIS-LINE-COUNT            PIC S9(9) COMP.
           05  SLIS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIS-COUNTRY-CODE          PIC X(2).
           05  SLIS-TREATY-REF            PIC X(12).
           05  SLIS-VOYAGE-REF            PIC X(16).
           05  SLIS-FILLER          PIC X(33).
