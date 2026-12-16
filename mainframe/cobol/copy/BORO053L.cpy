      * ==================================================================
      * COPYBOOK : BORO053L - EMEA1OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO053L.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(10).
           05  BORO-QUANTITY              PIC S9(9) COMP.
           05  BORO-COUNTRY-CODE          PIC X(2).
           05  BORO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORO-SURVEYOR-REF          PIC X(12).
           05  BORO-EXPIRY-DATE           PIC 9(8).
           05  BORO-EXPIRY-DATE-R REDEFINES BORO-EXPIRY-DATE.
               10  BORO-YYYY  PIC 9(4).
               10  BORO-MM    PIC 99.
               10  BORO-DD    PIC 99.
           05  BORO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORO-CURRENCY-CODE         PIC X(3).
           05  BORO-CREATED-BY            PIC X(12).
           05  BORO-FILLER          PIC X(25).
