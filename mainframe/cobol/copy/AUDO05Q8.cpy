      * ==================================================================
      * COPYBOOK : AUDO05Q8 - APAC1OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO05Q8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(12).
           05  AUDO-PORT-OF-LOADING       PIC X(5).
           05  AUDO-VESSEL-NAME           PIC X(40).
           05  AUDO-BROKER-REF            PIC X(14).
           05  AUDO-VOYAGE-REF            PIC X(16).
           05  AUDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDO-LIEN-FLAG             PIC X.
           05  AUDO-EXPIRY-DATE           PIC 9(8).
           05  AUDO-EXPIRY-DATE-R REDEFINES AUDO-EXPIRY-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDO-STATUS-CODE           PIC X(3).
           05  AUDO-FILLER          PIC X(24).
