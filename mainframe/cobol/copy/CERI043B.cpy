      * ==================================================================
      * COPYBOOK : CERI043B - BALTIC INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI043B.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(16).
           05  CERI-LINE-COUNT            PIC S9(9) COMP.
           05  CERI-APPROVED-FLAG         PIC X.
           05  CERI-COUNTRY-CODE          PIC X(2).
           05  CERI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERI-PORT-OF-DISCHARGE     PIC X(5).
           05  CERI-FILLER          PIC X(39).
