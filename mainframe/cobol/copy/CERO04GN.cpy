      * ==================================================================
      * COPYBOOK : CERO04GN - LEVANT OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO04GN.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(16).
           05  CERO-CANCELLED-FLAG        PIC X.
           05  CERO-UPDATED-TS            PIC X(26).
           05  CERO-BROKER-REF            PIC X(14).
           05  CERO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERO-PRIORITY              PIC S9(9) COMP.
           05  CERO-EFFECTIVE-DATE        PIC 9(8).
           05  CERO-EFFECTIVE-DATE-R REDEFINES CERO-EFFECTIVE-DATE.
               10  CERO-YYYY  PIC 9(4).
               10  CERO-MM    PIC 99.
               10  CERO-DD    PIC 99.
           05  CERO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERO-FILLER          PIC X(39).
