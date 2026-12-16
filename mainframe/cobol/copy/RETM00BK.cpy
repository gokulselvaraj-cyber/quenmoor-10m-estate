      * ==================================================================
      * COPYBOOK : RETM00BK - MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM00BK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(12).
           05  RETM-TREATY-REF            PIC X(12).
           05  RETM-INSURED-NAME          PIC X(60).
           05  RETM-LIEN-FLAG             PIC X.
           05  RETM-SETTLEMENT-DATE       PIC 9(8).
           05  RETM-SETTLEMENT-DATE-R REDEFINES RETM-SETTLEMENT-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-COUNTRY-CODE          PIC X(2).
           05  RETM-BROKER-REF            PIC X(14).
           05  RETM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETM-REMARKS               PIC X(120).
           05  RETM-CREATED-BY            PIC X(12).
           05  RETM-FILLER          PIC X(24).
