<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-excess-search: offshore excess for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Excess" />
</jsp:include>
<div class="qnm-page qnm-offshore-excess">
  <h1>Offshore Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Offshore ref</th>
      <th>Voyage ref</th>
      <th>Currency code</th>
      <th>Container count</th>
      <th>Settlement date</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreExcess.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.excessNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExcess.currencyCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(offshoreExcess.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${offshoreExcess.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExcess.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(offshoreExcess.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExcess.containerCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.effectiveDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.excessNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExcess.currencyCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreExcess.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreExcess.lineCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExcess.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreExcess.offshoreRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.excessNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.excessNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.excessNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExcess.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExcess.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-excess.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(offshoreExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <c:if test="${offshoreExcess.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-excess.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExcess.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-excess.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExcess.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExcess.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
