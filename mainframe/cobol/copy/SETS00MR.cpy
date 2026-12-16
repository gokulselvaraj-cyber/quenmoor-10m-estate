      * ==================================================================
      * COPYBOOK : SETS00MR - EMEA STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS00MR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(12).
           05  SETS-CANCELLED-FLAG        PIC X.
           05  SETS-VOYAGE-REF            PIC X(16).
           05  SETS-PORT-OF-DISCHARGE     PIC X(5).
           05  SETS-TREATY-REF            PIC X(12).
           05  SETS-STATUS-CODE           PIC X(3).
           05  SETS-COUNTRY-CODE          PIC X(2).
           05  SETS-SURVEYOR-REF          PIC X(12).
           05  SETS-APPROVED-FLAG         PIC X.
           05  SETS-LIEN-FLAG             PIC X.
           05  SETS-FILLER          PIC X(19).
