      * ==================================================================
      * COPYBOOK : RETM047K - BALTIC MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM047K.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(12).
           05  RETM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETM-STATUS-CODE           PIC X(3).
           05  RETM-VESSEL-NAME           PIC X(40).
           05  RETM-COUNTRY-CODE          PIC X(2).
           05  RETM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETM-PORT-OF-DISCHARGE     PIC X(5).
           05  RETM-VOYAGE-REF            PIC X(16).
           05  RETM-SETTLEMENT-DATE       PIC 9(8).
           05  RETM-SETTLEMENT-DATE-R REDEFINES RETM-SETTLEMENT-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-LIEN-FLAG             PIC X.
           05  RETM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETM-CREATED-BY            PIC X(12).
           05  RETM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETM-FILLER          PIC X(24).
