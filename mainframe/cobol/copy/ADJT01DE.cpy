      * ==================================================================
      * COPYBOOK : ADJT01DE - APAC TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT01DE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(12).
           05  ADJT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJT-CREATED-TS            PIC X(26).
           05  ADJT-STATUS-CODE           PIC X(3).
           05  ADJT-TREATY-REF            PIC X(12).
           05  ADJT-LIEN-FLAG             PIC X.
           05  ADJT-VOYAGE-REF            PIC X(16).
           05  ADJT-EXPIRY-DATE           PIC 9(8).
           05  ADJT-EXPIRY-DATE-R REDEFINES ADJT-EXPIRY-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-FILLER          PIC X(18).
