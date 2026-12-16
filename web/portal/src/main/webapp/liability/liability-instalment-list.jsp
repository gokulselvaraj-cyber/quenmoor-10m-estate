<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-instalment-list: liability instalment for the monthly bordereau --%>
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
  <c:choose>
    <c:when test="${liabilityInstalment.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInstalment.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityInstalment.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInstalment.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-instalment.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInstalment.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInstalment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-instalment.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityInstalment.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityInstalment.liabilityRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInstalment.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
