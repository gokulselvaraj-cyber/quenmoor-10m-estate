      * ==================================================================
      * COPYBOOK : INSP02BR - NORDIC PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP02BR.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-PORT-OF-DISCHARGE     PIC X(5).
           05  INSP-REMARKS               PIC X(120).
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-CURRENCY-CODE         PIC X(3).
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-UPDATED-TS            PIC X(26).
           05  INSP-TREATY-REF            PIC X(12).
           05  INSP-FILLER          PIC X(31).
