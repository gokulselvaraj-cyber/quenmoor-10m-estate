      * ==================================================================
      * COPYBOOK : CLAL058D - EMEA1LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL058D.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-LIEN-FLAG             PIC X.
           05  CLAL-SURVEYOR-REF          PIC X(12).
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-PERIL-CODE            PIC X(4).
           05  CLAL-CREATED-BY            PIC X(12).
           05  CLAL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAL-LINE-COUNT            PIC S9(9) COMP.
           05  CLAL-STATUS-CODE           PIC X(3).
           05  CLAL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAL-COUNTRY-CODE          PIC X(2).
           05  CLAL-FILLER          PIC X(29).
