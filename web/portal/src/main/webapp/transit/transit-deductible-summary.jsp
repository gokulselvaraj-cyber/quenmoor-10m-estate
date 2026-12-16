<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-deductible-summary: transit deductible for sanction screening --%>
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
  <c:if test="${transitDeductible.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-deductible.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitDeductible.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-deductible.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitDeductible.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${transitDeductible.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-deductible.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitDeductible.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitDeductible.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitDeductible.countryCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitDeductible.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${transitDeductible.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-deductible.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitDeductible.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${transitDeductible.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-deductible.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(transitDeductible.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${transitDeductible.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-deductible.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitDeductible.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-deductible.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitDeductible.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitDeductible.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${transitDeductible.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-deductible.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitDeductible.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitDeductible.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-deductible.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitDeductible.deductibleNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitDeductible.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${transitDeductible.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-deductible.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitDeductible.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-deductible.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitDeductible.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitDeductible.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitDeductible.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-deductible.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitDeductible.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitDeductible.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${transitDeductible.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDeductible.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitDeductible.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-deductible.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitDeductible.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
