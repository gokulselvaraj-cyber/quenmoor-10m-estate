      * ==================================================================
      * COPYBOOK : LINI04WI - LEVANT INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI04WI.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(10).
           05  LINI-SETTLEMENT-DATE       PIC 9(8).
           05  LINI-SETTLEMENT-DATE-R REDEFINES LINI-SETTLEMENT-DATE.
               10  LINI-YYYY  PIC 9(4).
               10  LINI-MM    PIC 99.
               10  LINI-DD    PIC 99.
           05  LINI-CANCELLED-FLAG        PIC X.
           05  LINI-VOYAGE-REF            PIC X(16).
           05  LINI-LIEN-FLAG             PIC X.
           05  LINI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINI-TREATY-REF            PIC X(12).
           05  LINI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINI-SURVEYOR-REF          PIC X(12).
           05  LINI-FILLER          PIC X(34).
