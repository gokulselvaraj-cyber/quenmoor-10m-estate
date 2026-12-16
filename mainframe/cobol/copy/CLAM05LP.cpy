      * ==================================================================
      * COPYBOOK : CLAM05LP - APAC1MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM05LP.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(12).
           05  CLAM-COUNTRY-CODE          PIC X(2).
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-STATUS-CODE           PIC X(3).
           05  CLAM-APPROVED-FLAG         PIC X.
           05  CLAM-BROKER-REF            PIC X(14).
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-PORT-OF-LOADING       PIC X(5).
           05  CLAM-SURVEYOR-REF          PIC X(12).
           05  CLAM-CREATED-TS            PIC X(26).
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(29).
