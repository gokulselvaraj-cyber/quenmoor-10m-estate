<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-instalment-search: liability instalment when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Instalment" />
</jsp:include>
<div class="qnm-page qnm-liability-instalment">
  <h1>Liability Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Liability ref</th>
      <th>Cargo class</th>
      <th>Broker ref</th>
      <th>Remarks</th>
      <th>Port of loading</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityInstalment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(liabilityInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityInstalment.surveyorRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInstalment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityInstalment.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityInstalment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${liabilityInstalment.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-instalment.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityInstalment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${liabilityInstalment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInstalment.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-instalment.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityInstalment.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityInstalment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityInstalment.liabilityRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInstalment.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityInstalment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityInstalment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${liabilityInstalment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityInstalment.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${liabilityInstalment.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInstalment.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInstalment.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityInstalment.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInstalment.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityInstalment.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-instalment.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(liabilityInstalment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${liabilityInstalment.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-instalment.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityInstalment.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${liabilityInstalment.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityInstalment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityInstalment.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityInstalment.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInstalment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityInstalment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${liabilityInstalment.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-instalment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInstalment.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityInstalment.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityInstalment.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-instalment.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityInstalment.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${liabilityInstalment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityInstalment.containerCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInstalment.containerCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
