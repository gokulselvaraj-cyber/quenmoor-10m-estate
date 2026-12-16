<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-coverage-search: hull coverage when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Coverage" />
</jsp:include>
<div class="qnm-page qnm-hull-coverage">
  <h1>Hull Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Hull ref</th>
      <th>Created ts</th>
      <th>Line count</th>
      <th>Country code</th>
      <th>Peril code</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullCoverage.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-coverage.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCoverage.approvedFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCoverage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCoverage.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-coverage.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCoverage.lineCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCoverage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullCoverage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCoverage.coverageNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCoverage.coverageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCoverage.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-coverage.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullCoverage.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-coverage.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullCoverage.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-coverage.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCoverage.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCoverage.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-coverage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullCoverage.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCoverage.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCoverage.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullCoverage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="coverageNo">Coverage no</label>
    <input type="text" id="coverageNo" name="coverageNo" value="${fn:escapeXml(hullCoverage.coverageNo)}" />
    <span class="hint"><fmt:message key="hint.coverage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullCoverage.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${hullCoverage.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-coverage.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullCoverage.coverageNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCoverage.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCoverage.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCoverage.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCoverage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCoverage.currencyCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCoverage.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCoverage.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-coverage.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullCoverage.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-coverage.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
