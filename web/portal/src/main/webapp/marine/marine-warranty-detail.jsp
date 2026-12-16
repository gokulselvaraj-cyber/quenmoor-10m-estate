<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-warranty-detail: marine warranty when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Warranty" />
</jsp:include>
<div class="qnm-page qnm-marine-warranty">
  <h1>Marine Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Marine ref</th>
      <th>Gross weight kg</th>
      <th>Broker ref</th>
      <th>Updated ts</th>
      <th>Cargo class</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineWarranty.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-warranty.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineWarranty.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineWarranty.cargoClass == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-warranty.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineWarranty.marineRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineWarranty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${marineWarranty.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-warranty.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.warrantyNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineWarranty.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
