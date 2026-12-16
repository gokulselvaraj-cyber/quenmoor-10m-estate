<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-document-detail: broker document when the vessel changes flag --%>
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
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerDocument.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${brokerDocument.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-document.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(brokerDocument.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(brokerDocument.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerDocument.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDocument.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDocument.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-document.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerDocument.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-document.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerDocument.grossAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDocument.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerDocument.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-document.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerDocument.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${brokerDocument.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-document.treaty-ref.notice" />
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
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerDocument.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerDocument.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerDocument.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
