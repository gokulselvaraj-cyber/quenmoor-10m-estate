      * ==================================================================
      * COPYBOOK : ALLO06RA - NORDIC1OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO06RA.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(16).
           05  ALLO-LINE-COUNT            PIC S9(9) COMP.
           05  ALLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLO-BROKER-REF            PIC X(14).
           05  ALLO-COUNTRY-CODE          PIC X(2).
           05  ALLO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLO-SURVEYOR-REF          PIC X(12).
           05  ALLO-CONTACT-EMAIL         PIC X(80).
           05  ALLO-PRIORITY              PIC S9(9) COMP.
           05  ALLO-FILLER          PIC X(38).
