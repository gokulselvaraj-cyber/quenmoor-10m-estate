      * ==================================================================
      * COPYBOOK : CLAL01CD - APAC LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL01CD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-STATUS-CODE           PIC X(3).
           05  CLAL-CONTACT-EMAIL         PIC X(80).
           05  CLAL-BROKER-REF            PIC X(14).
           05  CLAL-LIEN-FLAG             PIC X.
           05  CLAL-SETTLEMENT-DATE       PIC 9(8).
           05  CLAL-SETTLEMENT-DATE-R REDEFINES CLAL-SETTLEMENT-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAL-QUANTITY              PIC S9(9) COMP.
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAL-FILLER          PIC X(29).
