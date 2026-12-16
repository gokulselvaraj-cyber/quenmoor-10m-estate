      * ==================================================================
      * COPYBOOK : ENDS03UH - GULF STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS03UH.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(10).
           05  ENDS-LINE-COUNT            PIC S9(9) COMP.
           05  ENDS-VESSEL-NAME           PIC X(40).
           05  ENDS-QUANTITY              PIC S9(9) COMP.
           05  ENDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDS-CONTACT-EMAIL         PIC X(80).
           05  ENDS-PERIL-CODE            PIC X(4).
           05  ENDS-PORT-OF-LOADING       PIC X(5).
           05  ENDS-EXPIRY-DATE           PIC 9(8).
           05  ENDS-EXPIRY-DATE-R REDEFINES ENDS-EXPIRY-DATE.
               10  ENDS-YYYY  PIC 9(4).
               10  ENDS-MM    PIC 99.
               10  ENDS-DD    PIC 99.
           05  ENDS-CANCELLED-FLAG        PIC X.
           05  ENDS-STATUS-CODE           PIC X(3).
           05  ENDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDS-CREATED-BY            PIC X(12).
           05  ENDS-FILLER          PIC X(33).
