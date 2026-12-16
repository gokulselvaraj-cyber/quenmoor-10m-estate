      * ==================================================================
      * COPYBOOK : INSI078F - IBERIA1INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI078F.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-EXPIRY-DATE           PIC 9(8).
           05  INSI-EXPIRY-DATE-R REDEFINES INSI-EXPIRY-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-COUNTRY-CODE          PIC X(2).
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-FILLER          PIC X(31).
