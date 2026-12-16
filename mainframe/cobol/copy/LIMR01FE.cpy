      * ==================================================================
      * COPYBOOK : LIMR01FE - APAC REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR01FE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-LINE-COUNT            PIC S9(9) COMP.
           05  LIMR-EFFECTIVE-DATE        PIC 9(8).
           05  LIMR-EFFECTIVE-DATE-R REDEFINES LIMR-EFFECTIVE-DATE.
               10  LIMR-YYYY  PIC 9(4).
               10  LIMR-MM    PIC 99.
               10  LIMR-DD    PIC 99.
           05  LIMR-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMR-REMARKS               PIC X(120).
           05  LIMR-PORT-OF-LOADING       PIC X(5).
           05  LIMR-BROKER-REF            PIC X(14).
           05  LIMR-VESSEL-NAME           PIC X(40).
           05  LIMR-LIEN-FLAG             PIC X.
           05  LIMR-QUANTITY              PIC S9(9) COMP.
           05  LIMR-TREATY-REF            PIC X(12).
           05  LIMR-FILLER          PIC X(18).
