      * ==================================================================
      * COPYBOOK : VOYI005C - INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI005C.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(12).
           05  VOYI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYI-CANCELLED-FLAG        PIC X.
           05  VOYI-REMARKS               PIC X(120).
           05  VOYI-LINE-COUNT            PIC S9(9) COMP.
           05  VOYI-PORT-OF-LOADING       PIC X(5).
           05  VOYI-SURVEYOR-REF          PIC X(12).
           05  VOYI-TREATY-REF            PIC X(12).
           05  VOYI-FILLER          PIC X(16).
