      * ==================================================================
      * COPYBOOK : ENDS06MH - AMER1STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS06MH.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(12).
           05  ENDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDS-CONTACT-EMAIL         PIC X(80).
           05  ENDS-LINE-COUNT            PIC S9(9) COMP.
           05  ENDS-TREATY-REF            PIC X(12).
           05  ENDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDS-PERIL-CODE            PIC X(4).
           05  ENDS-PORT-OF-LOADING       PIC X(5).
           05  ENDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDS-CANCELLED-FLAG        PIC X.
           05  ENDS-FILLER          PIC X(33).
