      * ==================================================================
      * COPYBOOK : TRER0148 - APAC REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER0148.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(10).
           05  TRER-STATUS-CODE           PIC X(3).
           05  TRER-PERIL-CODE            PIC X(4).
           05  TRER-CONTACT-EMAIL         PIC X(80).
           05  TRER-UPDATED-TS            PIC X(26).
           05  TRER-REMARKS               PIC X(120).
           05  TRER-EFFECTIVE-DATE        PIC 9(8).
           05  TRER-EFFECTIVE-DATE-R REDEFINES TRER-EFFECTIVE-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-INSURED-NAME          PIC X(60).
           05  TRER-FILLER          PIC X(24).
