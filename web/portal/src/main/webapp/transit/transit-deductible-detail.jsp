<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-deductible-detail: transit deductible when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Deductible" />
</jsp:include>
<div class="qnm-page qnm-transit-deductible">
  <h1>Transit Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Transit ref</th>
      <th>Cargo class</th>
      <th>Effective date</th>
      <th>Sum insured</th>
      <th>Created by</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitDeductible.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitDeductible.deductibleNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.deductibleNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitDeductible.sumInsured == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitDeductible.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-deductible.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitDeductible.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitDeductible.deductibleNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitDeductible.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-deductible.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitDeductible.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitDeductible.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
