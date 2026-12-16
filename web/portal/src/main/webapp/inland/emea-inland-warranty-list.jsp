<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-warranty-list: emea inland warranty when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Warranty" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-warranty">
  <h1>Emea Inland Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Inland ref</th>
      <th>Reserve amount</th>
      <th>Sum insured</th>
      <th>Vessel name</th>
      <th>Tax amount</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaInlandWarranty.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-warranty.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandWarranty.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-warranty.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandWarranty.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandWarranty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandWarranty.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-warranty.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaInlandWarranty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaInlandWarranty.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-warranty.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandWarranty.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-warranty.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandWarranty.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-warranty.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandWarranty.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-warranty.container-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
