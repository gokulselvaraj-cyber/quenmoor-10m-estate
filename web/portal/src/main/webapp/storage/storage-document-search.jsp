<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-document-search: storage document for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Document" />
</jsp:include>
<div class="qnm-page qnm-storage-document">
  <h1>Storage Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Storage ref</th>
      <th>Port of loading</th>
      <th>Status code</th>
      <th>Port of discharge</th>
      <th>Quantity</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageDocument.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-document.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${storageDocument.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-document.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageDocument.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageDocument.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageDocument.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${storageDocument.portOfLoading == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageDocument.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${storageDocument.documentNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-document.document-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageDocument.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-document.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageDocument.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="documentNo">Document no</label>
    <input type="text" id="documentNo" name="documentNo" value="${fn:escapeXml(storageDocument.documentNo)}" />
    <span class="hint"><fmt:message key="hint.document-no" /></span>
  </div>
  <c:if test="${storageDocument.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-document.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageDocument.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-document.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageDocument.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageDocument.ratePct == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageDocument.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-document.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageDocument.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${storageDocument.documentNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.documentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageDocument.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageDocument.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageDocument.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageDocument.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-document.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${storageDocument.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-document.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${storageDocument.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-document.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageDocument.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-document.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageDocument.netAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageDocument.quantity == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDocument.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(storageDocument.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(storageDocument.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${storageDocument.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-document.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
