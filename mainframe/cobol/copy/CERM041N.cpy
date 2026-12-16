      * ==================================================================
      * COPYBOOK : CERM041N - BALTIC MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM041N.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(16).
           05  CERM-VOYAGE-REF            PIC X(16).
           05  CERM-COUNTRY-CODE          PIC X(2).
           05  CERM-UPDATED-TS            PIC X(26).
           05  CERM-EFFECTIVE-DATE        PIC 9(8).
           05  CERM-EFFECTIVE-DATE-R REDEFINES CERM-EFFECTIVE-DATE.
               10  CERM-YYYY  PIC 9(4).
               10  CERM-MM    PIC 99.
               10  CERM-DD    PIC 99.
           05  CERM-CANCELLED-FLAG        PIC X.
           05  CERM-LIEN-FLAG             PIC X.
           05  CERM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERM-CREATED-BY            PIC X(12).
           05  CERM-TREATY-REF            PIC X(12).
           05  CERM-CURRENCY-CODE         PIC X(3).
           05  CERM-FILLER          PIC X(27).
