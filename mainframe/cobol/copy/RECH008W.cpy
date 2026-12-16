      * ==================================================================
      * COPYBOOK : RECH008W - HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH008W.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(12).
           05  RECH-STATUS-CODE           PIC X(3).
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECH-COUNTRY-CODE          PIC X(2).
           05  RECH-BROKER-REF            PIC X(14).
           05  RECH-CURRENCY-CODE         PIC X(3).
           05  RECH-SURVEYOR-REF          PIC X(12).
           05  RECH-PRIORITY              PIC S9(9) COMP.
           05  RECH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECH-LIEN-FLAG             PIC X.
           05  RECH-FILLER          PIC X(24).
