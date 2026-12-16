      * ==================================================================
      * COPYBOOK : INSB05UF - APAC1BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB05UF.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(10).
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-EFFECTIVE-DATE        PIC 9(8).
           05  INSB-EFFECTIVE-DATE-R REDEFINES INSB-EFFECTIVE-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-QUANTITY              PIC S9(9) COMP.
           05  INSB-STATUS-CODE           PIC X(3).
           05  INSB-TREATY-REF            PIC X(12).
           05  INSB-LINE-COUNT            PIC S9(9) COMP.
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-COUNTRY-CODE          PIC X(2).
           05  INSB-FILLER          PIC X(31).
