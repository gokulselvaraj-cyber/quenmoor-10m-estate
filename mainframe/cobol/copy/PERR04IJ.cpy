      * ==================================================================
      * COPYBOOK : PERR04IJ - LEVANT REINSURANCE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERR04IJ.
           05  PERR-REC-TYPE        PIC X(2).
           05  PERR-PERIL-NO              PIC X(12).
           05  PERR-REINSURANCE-REF       PIC X(10).
           05  PERR-VESSEL-NAME           PIC X(40).
           05  PERR-VOYAGE-REF            PIC X(16).
           05  PERR-APPROVED-FLAG         PIC X.
           05  PERR-REMARKS               PIC X(120).
           05  PERR-EFFECTIVE-DATE        PIC 9(8).
           05  PERR-EFFECTIVE-DATE-R REDEFINES PERR-EFFECTIVE-DATE.
               10  PERR-YYYY  PIC 9(4).
               10  PERR-MM    PIC 99.
               10  PERR-DD    PIC 99.
           05  PERR-CREATED-TS            PIC X(26).
           05  PERR-CREATED-BY            PIC X(12).
           05  PERR-TREATY-REF            PIC X(12).
           05  PERR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERR-PERIL-CODE            PIC X(4).
           05  PERR-CONTACT-EMAIL         PIC X(80).
           05  PERR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERR-FILLER          PIC X(35).
