<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-coverage-list: offshore coverage before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Coverage" />
</jsp:include>
<div class="qnm-page qnm-offshore-coverage">
  <h1>Offshore Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Offshore ref</th>
      <th>Updated ts</th>
      <th>Container count</th>
      <th>Lien flag</th>
      <th>Gross amount</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreCoverage.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCoverage.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCoverage.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-coverage.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCoverage.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-coverage.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCoverage.coverageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCoverage.ratePct == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCoverage.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCoverage.coverageNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(offshoreCoverage.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${offshoreCoverage.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreCoverage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCoverage.coverageNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.coverageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCoverage.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-coverage.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreCoverage.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreCoverage.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-coverage.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCoverage.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-coverage.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCoverage.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-coverage.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCoverage.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCoverage.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.statusCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
