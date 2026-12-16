<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-hold-summary: cargo hold for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Hold" />
</jsp:include>
<div class="qnm-page qnm-cargo-hold">
  <h1>Cargo Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Cargo ref</th>
      <th>Container count</th>
      <th>Line count</th>
      <th>Settlement date</th>
      <th>Rate pct</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoHold.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-hold.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoHold.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoHold.lineCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoHold.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoHold.lineCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoHold.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoHold.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-hold.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoHold.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoHold.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoHold.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoHold.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoHold.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoHold.holdNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-hold.hold-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoHold.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-hold.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoHold.lineCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoHold.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoHold.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-hold.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoHold.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoHold.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${cargoHold.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-hold.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoHold.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${cargoHold.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-hold.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoHold.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-hold.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoHold.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${cargoHold.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-hold.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoHold.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-hold.container-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
