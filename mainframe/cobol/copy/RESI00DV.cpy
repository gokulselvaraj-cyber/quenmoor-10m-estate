      * ==================================================================
      * COPYBOOK : RESI00DV - INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI00DV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(16).
           05  RESI-UPDATED-TS            PIC X(26).
           05  RESI-QUANTITY              PIC S9(9) COMP.
           05  RESI-CANCELLED-FLAG        PIC X.
           05  RESI-PRIORITY              PIC S9(9) COMP.
           05  RESI-VESSEL-NAME           PIC X(40).
           05  RESI-EXPIRY-DATE           PIC 9(8).
           05  RESI-EXPIRY-DATE-R REDEFINES RESI-EXPIRY-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-PORT-OF-LOADING       PIC X(5).
           05  RESI-TREATY-REF            PIC X(12).
           05  RESI-STATUS-CODE           PIC X(3).
           05  RESI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESI-PERIL-CODE            PIC X(4).
           05  RESI-FILLER          PIC X(35).
