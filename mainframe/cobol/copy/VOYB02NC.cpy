      * ==================================================================
      * COPYBOOK : VOYB02NC - NORDIC BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB02NC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(12).
           05  VOYB-CREATED-TS            PIC X(26).
           05  VOYB-APPROVED-FLAG         PIC X.
           05  VOYB-LIEN-FLAG             PIC X.
           05  VOYB-PRIORITY              PIC S9(9) COMP.
           05  VOYB-CURRENCY-CODE         PIC X(3).
           05  VOYB-CANCELLED-FLAG        PIC X.
           05  VOYB-EXPIRY-DATE           PIC 9(8).
           05  VOYB-EXPIRY-DATE-R REDEFINES VOYB-EXPIRY-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-FILLER          PIC X(16).
