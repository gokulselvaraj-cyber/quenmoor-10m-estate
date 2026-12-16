<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-document-list: broker document ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Document" />
</jsp:include>
<div class="qnm-page qnm-broker-document">
  <h1>Broker Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Broker ref</th>
      <th>Port of discharge</th>
      <th>Treaty ref</th>
      <th>Peril code</th>
      <th>Created by</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerDocument.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-document.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDocument.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-document.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerDocument.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDocument.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerDocument.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerDocument.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-document.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerDocument.portOfLoading == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDocument.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDocument.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-document.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerDocument.expiryDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDocument.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerDocument.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerDocument.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-document.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDocument.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-document.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerDocument.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="documentNo">Document no</label>
    <input type="text" id="documentNo" name="documentNo" value="${fn:escapeXml(brokerDocument.documentNo)}" />
    <span class="hint"><fmt:message key="hint.document-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerDocument.createdBy == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDocument.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDocument.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-document.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerDocument.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDocument.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDocument.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-document.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDocument.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-document.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerDocument.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
