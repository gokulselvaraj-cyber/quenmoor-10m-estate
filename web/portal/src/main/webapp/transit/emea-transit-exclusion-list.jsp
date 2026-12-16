<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-exclusion-list: emea transit exclusion for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Exclusion" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-exclusion">
  <h1>Emea Transit Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Transit ref</th>
      <th>Broker ref</th>
      <th>Created ts</th>
      <th>Insured name</th>
      <th>Effective date</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaTransitExclusion.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitExclusion.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitExclusion.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitExclusion.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(emeaTransitExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${emeaTransitExclusion.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-exclusion.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitExclusion.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-exclusion.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(emeaTransitExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitExclusion.transitRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitExclusion.transitRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
