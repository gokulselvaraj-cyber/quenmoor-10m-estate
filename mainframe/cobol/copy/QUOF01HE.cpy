      * ==================================================================
      * COPYBOOK : QUOF01HE - APAC FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF01HE.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(16).
           05  QUOF-STATUS-CODE           PIC X(3).
           05  QUOF-VOYAGE-REF            PIC X(16).
           05  QUOF-SETTLEMENT-DATE       PIC 9(8).
           05  QUOF-SETTLEMENT-DATE-R REDEFINES QUOF-SETTLEMENT-DATE.
               10  QUOF-YYYY  PIC 9(4).
               10  QUOF-MM    PIC 99.
               10  QUOF-DD    PIC 99.
           05  QUOF-CURRENCY-CODE         PIC X(3).
           05  QUOF-UPDATED-TS            PIC X(26).
           05  QUOF-CREATED-TS            PIC X(26).
           05  QUOF-PRIORITY              PIC S9(9) COMP.
           05  QUOF-QUANTITY              PIC S9(9) COMP.
           05  QUOF-COUNTRY-CODE          PIC X(2).
           05  QUOF-INSURED-NAME          PIC X(60).
           05  QUOF-FILLER          PIC X(18).
