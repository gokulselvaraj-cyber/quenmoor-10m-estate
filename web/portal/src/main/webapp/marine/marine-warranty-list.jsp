<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-warranty-list: marine warranty ahead of the audit cut-off --%>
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
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineWarranty.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${marineWarranty.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-warranty.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineWarranty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineWarranty.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${marineWarranty.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-warranty.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineWarranty.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineWarranty.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-warranty.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.settlement-date.notice" />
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
  <c:choose>
    <c:when test="${marineWarranty.settlementDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineWarranty.updatedTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.warrantyNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-warranty.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineWarranty.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(marineWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:if test="${marineWarranty.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineWarranty.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineWarranty.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineWarranty.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${marineWarranty.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineWarranty.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineWarranty.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(marineWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:if test="${marineWarranty.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-warranty.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineWarranty.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineWarranty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineWarranty.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-warranty.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineWarranty.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-warranty.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
