<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-certificate-edit: broker certificate once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Certificate" />
</jsp:include>
<div class="qnm-page qnm-broker-certificate">
  <h1>Broker Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Broker ref</th>
      <th>Contact email</th>
      <th>Remarks</th>
      <th>Expiry date</th>
      <th>Voyage ref</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerCertificate.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCertificate.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerCertificate.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerCertificate.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCertificate.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCertificate.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-certificate.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerCertificate.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerCertificate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${brokerCertificate.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-certificate.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCertificate.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCertificate.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerCertificate.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCertificate.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerCertificate.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${brokerCertificate.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-certificate.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerCertificate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
