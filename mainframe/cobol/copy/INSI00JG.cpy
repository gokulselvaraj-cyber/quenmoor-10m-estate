      * ==================================================================
      * COPYBOOK : INSI00JG - INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI00JG.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-COUNTRY-CODE          PIC X(2).
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-FILLER          PIC X(20).
