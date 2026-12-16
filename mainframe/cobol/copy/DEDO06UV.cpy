      * ==================================================================
      * COPYBOOK : DEDO06UV - NORDIC1OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO06UV.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(10).
           05  DEDO-LIEN-FLAG             PIC X.
           05  DEDO-COUNTRY-CODE          PIC X(2).
           05  DEDO-CREATED-BY            PIC X(12).
           05  DEDO-CURRENCY-CODE         PIC X(3).
           05  DEDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDO-VOYAGE-REF            PIC X(16).
           05  DEDO-SURVEYOR-REF          PIC X(12).
           05  DEDO-PORT-OF-LOADING       PIC X(5).
           05  DEDO-STATUS-CODE           PIC X(3).
           05  DEDO-CANCELLED-FLAG        PIC X.
           05  DEDO-FILLER          PIC X(23).
