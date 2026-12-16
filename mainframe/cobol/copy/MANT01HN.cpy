      * ==================================================================
      * COPYBOOK : MANT01HN - APAC TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT01HN.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(16).
           05  MANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANT-PRIORITY              PIC S9(9) COMP.
           05  MANT-LINE-COUNT            PIC S9(9) COMP.
           05  MANT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANT-CONTACT-EMAIL         PIC X(80).
           05  MANT-PERIL-CODE            PIC X(4).
           05  MANT-STATUS-CODE           PIC X(3).
           05  MANT-FILLER          PIC X(27).
