      * ==================================================================
      * COPYBOOK : SURL02BS - NORDIC LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL02BS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(12).
           05  SURL-PRIORITY              PIC S9(9) COMP.
           05  SURL-VOYAGE-REF            PIC X(16).
           05  SURL-CREATED-BY            PIC X(12).
           05  SURL-LINE-COUNT            PIC S9(9) COMP.
           05  SURL-LIEN-FLAG             PIC X.
           05  SURL-STATUS-CODE           PIC X(3).
           05  SURL-BROKER-REF            PIC X(14).
           05  SURL-VESSEL-NAME           PIC X(40).
           05  SURL-FILLER          PIC X(32).
