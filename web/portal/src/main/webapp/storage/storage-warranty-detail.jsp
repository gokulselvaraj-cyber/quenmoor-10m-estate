<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-warranty-detail: storage warranty when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Warranty" />
</jsp:include>
<div class="qnm-page qnm-storage-warranty">
  <h1>Storage Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Storage ref</th>
      <th>Effective date</th>
      <th>Surveyor ref</th>
      <th>Gross weight kg</th>
      <th>Created ts</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageWarranty.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageWarranty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageWarranty.storageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageWarranty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-warranty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageWarranty.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageWarranty.warrantyNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.warrantyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageWarranty.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-warranty.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(storageWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:if test="${storageWarranty.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageWarranty.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-warranty.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageWarranty.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-warranty.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(storageWarranty.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(storageWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:if test="${storageWarranty.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-warranty.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageWarranty.taxAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageWarranty.taxAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageWarranty.warrantyNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageWarranty.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-warranty.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageWarranty.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageWarranty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-warranty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageWarranty.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(storageWarranty.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageWarranty.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${storageWarranty.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageWarranty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageWarranty.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageWarranty.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-warranty.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageWarranty.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageWarranty.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-warranty.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageWarranty.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-warranty.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageWarranty.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-warranty.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageWarranty.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageWarranty.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageWarranty.storageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageWarranty.storageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
