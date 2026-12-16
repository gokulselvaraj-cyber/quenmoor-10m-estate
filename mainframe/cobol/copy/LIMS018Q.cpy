      * ==================================================================
      * COPYBOOK : LIMS018Q - APAC STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS018Q.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(16).
           05  LIMS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMS-VOYAGE-REF            PIC X(16).
           05  LIMS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMS-BROKER-REF            PIC X(14).
           05  LIMS-CANCELLED-FLAG        PIC X.
           05  LIMS-CONTACT-EMAIL         PIC X(80).
           05  LIMS-EFFECTIVE-DATE        PIC 9(8).
           05  LIMS-EFFECTIVE-DATE-R REDEFINES LIMS-EFFECTIVE-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMS-LIEN-FLAG             PIC X.
           05  LIMS-PRIORITY              PIC S9(9) COMP.
           05  LIMS-REMARKS               PIC X(120).
           05  LIMS-FILLER          PIC X(18).
