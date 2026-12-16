      * ==================================================================
      * COPYBOOK : INSO034S - IBERIA OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO034S.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSO-FILLER          PIC X(20).
