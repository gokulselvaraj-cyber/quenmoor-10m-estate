<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-coverage-list: emea marine coverage before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Coverage" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-coverage">
  <h1>Emea Marine Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Marine ref</th>
      <th>Updated ts</th>
      <th>Sum insured</th>
      <th>Priority</th>
      <th>Cancelled flag</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaMarineCoverage.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaMarineCoverage.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-coverage.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCoverage.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-coverage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCoverage.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-coverage.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCoverage.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-coverage.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineCoverage.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCoverage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineCoverage.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCoverage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineCoverage.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCoverage.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaMarineCoverage.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineCoverage.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCoverage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineCoverage.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-coverage.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCoverage.coverageNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineCoverage.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCoverage.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(emeaMarineCoverage.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${emeaMarineCoverage.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCoverage.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-coverage.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCoverage.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-coverage.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
