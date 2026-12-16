      * ==================================================================
      * COPYBOOK : ENDL06PT - NORDIC1LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL06PT.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(16).
           05  ENDL-TREATY-REF            PIC X(12).
           05  ENDL-APPROVED-FLAG         PIC X.
           05  ENDL-STATUS-CODE           PIC X(3).
           05  ENDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDL-LIEN-FLAG             PIC X.
           05  ENDL-SURVEYOR-REF          PIC X(12).
           05  ENDL-CREATED-BY            PIC X(12).
           05  ENDL-FILLER          PIC X(33).
