<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-port-search: project port for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Port" />
</jsp:include>
<div class="qnm-page qnm-project-port">
  <h1>Project Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Project ref</th>
      <th>Priority</th>
      <th>Broker ref</th>
      <th>Effective date</th>
      <th>Quantity</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectPort.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${projectPort.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-port.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPort.portNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-port.port-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectPort.portNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-port.port-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectPort.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${projectPort.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-port.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectPort.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
