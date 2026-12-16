<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-coverage-search: marine coverage once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Coverage" />
</jsp:include>
<div class="qnm-page qnm-marine-coverage">
  <h1>Marine Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Marine ref</th>
      <th>Updated ts</th>
      <th>Effective date</th>
      <th>Settlement date</th>
      <th>Treaty ref</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineCoverage.cargoClass == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCoverage.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCoverage.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-coverage.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCoverage.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCoverage.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCoverage.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCoverage.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCoverage.effectiveDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCoverage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCoverage.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCoverage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCoverage.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-coverage.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineCoverage.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineCoverage.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${marineCoverage.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-coverage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineCoverage.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-coverage.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineCoverage.coverageNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCoverage.marineRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCoverage.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineCoverage.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${marineCoverage.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-coverage.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineCoverage.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-coverage.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineCoverage.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(marineCoverage.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${marineCoverage.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-coverage.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineCoverage.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-coverage.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="coverageNo">Coverage no</label>
    <input type="text" id="coverageNo" name="coverageNo" value="${fn:escapeXml(marineCoverage.coverageNo)}" />
    <span class="hint"><fmt:message key="hint.coverage-no" /></span>
  </div>
  <c:if test="${marineCoverage.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-coverage.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCoverage.marineRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCoverage.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCoverage.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-coverage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCoverage.coverageNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCoverage.coverageNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineCoverage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineCoverage.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineCoverage.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${marineCoverage.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineCoverage.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-coverage.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineCoverage.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineCoverage.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
