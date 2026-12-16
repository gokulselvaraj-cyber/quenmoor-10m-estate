<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-ledger-summary: cargo ledger ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Ledger" />
</jsp:include>
<div class="qnm-page qnm-cargo-ledger">
  <h1>Cargo Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Cargo ref</th>
      <th>Remarks</th>
      <th>Created ts</th>
      <th>Port of discharge</th>
      <th>Status code</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoLedger.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-ledger.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLedger.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-ledger.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLedger.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-ledger.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoLedger.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoLedger.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLedger.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoLedger.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-ledger.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLedger.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-ledger.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLedger.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-ledger.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoLedger.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLedger.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoLedger.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoLedger.lineCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLedger.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoLedger.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-ledger.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLedger.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-ledger.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoLedger.ledgerNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoLedger.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-ledger.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoLedger.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${cargoLedger.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-ledger.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLedger.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-ledger.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoLedger.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${cargoLedger.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-ledger.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoLedger.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLedger.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoLedger.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoLedger.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLedger.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
