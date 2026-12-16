<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-allocation-search: cargo allocation for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Allocation" />
</jsp:include>
<div class="qnm-page qnm-cargo-allocation">
  <h1>Cargo Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Cargo ref</th>
      <th>Vessel name</th>
      <th>Tax amount</th>
      <th>Lien flag</th>
      <th>Approved flag</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoAllocation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${cargoAllocation.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-allocation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-allocation.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-allocation.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoAllocation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoAllocation.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoAllocation.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-allocation.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-allocation.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-allocation.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-allocation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.allocationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-allocation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-allocation.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAllocation.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-allocation.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoAllocation.taxAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAllocation.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoAllocation.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-allocation.gross-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
