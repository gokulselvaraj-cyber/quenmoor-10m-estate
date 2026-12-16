      * ==================================================================
      * COPYBOOK : LIMS02CQ - NORDIC STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS02CQ.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(12).
           05  LIMS-CREATED-TS            PIC X(26).
           05  LIMS-INSURED-NAME          PIC X(60).
           05  LIMS-LINE-COUNT            PIC S9(9) COMP.
           05  LIMS-PERIL-CODE            PIC X(4).
           05  LIMS-COUNTRY-CODE          PIC X(2).
           05  LIMS-CURRENCY-CODE         PIC X(3).
           05  LIMS-REMARKS               PIC X(120).
           05  LIMS-BROKER-REF            PIC X(14).
           05  LIMS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMS-TREATY-REF            PIC X(12).
           05  LIMS-FILLER          PIC X(18).
