      * ==================================================================
      * COPYBOOK : QUOT008E - TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT008E.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(12).
           05  QUOT-CREATED-TS            PIC X(26).
           05  QUOT-STATUS-CODE           PIC X(3).
           05  QUOT-PERIL-CODE            PIC X(4).
           05  QUOT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOT-COUNTRY-CODE          PIC X(2).
           05  QUOT-SURVEYOR-REF          PIC X(12).
           05  QUOT-PRIORITY              PIC S9(9) COMP.
           05  QUOT-FILLER          PIC X(30).
