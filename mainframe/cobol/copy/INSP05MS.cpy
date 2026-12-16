      * ==================================================================
      * COPYBOOK : INSP05MS - APAC1PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP05MS.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-UPDATED-TS            PIC X(26).
           05  INSP-TREATY-REF            PIC X(12).
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSP-FILLER          PIC X(20).
