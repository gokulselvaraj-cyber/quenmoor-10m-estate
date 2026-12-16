      * ==================================================================
      * COPYBOOK : LIMS004Q - STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS004Q.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(12).
           05  LIMS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMS-CONTACT-EMAIL         PIC X(80).
           05  LIMS-APPROVED-FLAG         PIC X.
           05  LIMS-PERIL-CODE            PIC X(4).
           05  LIMS-PORT-OF-LOADING       PIC X(5).
           05  LIMS-TREATY-REF            PIC X(12).
           05  LIMS-CURRENCY-CODE         PIC X(3).
           05  LIMS-VESSEL-NAME           PIC X(40).
           05  LIMS-SURVEYOR-REF          PIC X(12).
           05  LIMS-EXPIRY-DATE           PIC 9(8).
           05  LIMS-EXPIRY-DATE-R REDEFINES LIMS-EXPIRY-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-VOYAGE-REF            PIC X(16).
           05  LIMS-FILLER          PIC X(18).
