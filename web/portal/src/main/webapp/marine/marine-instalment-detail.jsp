<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-instalment-detail: marine instalment once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Instalment" />
</jsp:include>
<div class="qnm-page qnm-marine-instalment">
  <h1>Marine Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Marine ref</th>
      <th>Cancelled flag</th>
      <th>Surveyor ref</th>
      <th>Expiry date</th>
      <th>Broker ref</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineInstalment.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-instalment.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInstalment.expiryDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInstalment.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineInstalment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${marineInstalment.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-instalment.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInstalment.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInstalment.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineInstalment.instalmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-instalment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-instalment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInstalment.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInstalment.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineInstalment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineInstalment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${marineInstalment.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-instalment.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineInstalment.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${marineInstalment.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-instalment.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineInstalment.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${marineInstalment.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-instalment.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineInstalment.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-instalment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInstalment.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInstalment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineInstalment.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInstalment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineInstalment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${marineInstalment.marineRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInstalment.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marineInstalment.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineInstalment.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInstalment.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineInstalment.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${marineInstalment.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInstalment.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInstalment.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(marineInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineInstalment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineInstalment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineInstalment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
