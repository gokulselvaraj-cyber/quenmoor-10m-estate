      * ==================================================================
      * COPYBOOK : PERR02AJ - NORDIC REINSURANCE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERR02AJ.
           05  PERR-REC-TYPE        PIC X(2).
           05  PERR-PERIL-NO              PIC X(12).
           05  PERR-REINSURANCE-REF       PIC X(16).
           05  PERR-VOYAGE-REF            PIC X(16).
           05  PERR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERR-PORT-OF-DISCHARGE     PIC X(5).
           05  PERR-REMARKS               PIC X(120).
           05  PERR-BROKER-REF            PIC X(14).
           05  PERR-EFFECTIVE-DATE        PIC 9(8).
           05  PERR-EFFECTIVE-DATE-R REDEFINES PERR-EFFECTIVE-DATE.
               10  PERR-YYYY  PIC 9(4).
               10  PERR-MM    PIC 99.
               10  PERR-DD    PIC 99.
           05  PERR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERR-QUANTITY              PIC S9(9) COMP.
           05  PERR-CREATED-BY            PIC X(12).
           05  PERR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERR-FILLER          PIC X(35).
