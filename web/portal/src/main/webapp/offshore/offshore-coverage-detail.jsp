<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-coverage-detail: offshore coverage for sanction screening --%>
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
  <c:if test="${offshoreCoverage.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-coverage.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCoverage.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-coverage.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreCoverage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(offshoreCoverage.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreCoverage.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCoverage.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreCoverage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCoverage.updatedTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreCoverage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCoverage.coverageNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.coverageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCoverage.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-coverage.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreCoverage.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreCoverage.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-coverage.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCoverage.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCoverage.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCoverage.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-coverage.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCoverage.ratePct == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCoverage.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCoverage.countryCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCoverage.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-coverage.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCoverage.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-coverage.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCoverage.ratePct == 'C'}">
      <span class="badge badge-ok">Active</span>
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
  <div class="qnm-field">
    <label for="coverageNo">Coverage no</label>
    <input type="text" id="coverageNo" name="coverageNo" value="${fn:escapeXml(offshoreCoverage.coverageNo)}" />
    <span class="hint"><fmt:message key="hint.coverage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreCoverage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreCoverage.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCoverage.countryCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
