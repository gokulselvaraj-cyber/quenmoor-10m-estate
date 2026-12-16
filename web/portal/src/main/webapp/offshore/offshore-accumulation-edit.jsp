<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-accumulation-edit: offshore accumulation so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Accumulation" />
</jsp:include>
<div class="qnm-page qnm-offshore-accumulation">
  <h1>Offshore Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Offshore ref</th>
      <th>Cargo class</th>
      <th>Surveyor ref</th>
      <th>Lien flag</th>
      <th>Insured name</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreAccumulation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${offshoreAccumulation.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-accumulation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAccumulation.cargoClass == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAccumulation.currencyCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAccumulation.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreAccumulation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${offshoreAccumulation.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-accumulation.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreAccumulation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${offshoreAccumulation.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-accumulation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAccumulation.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-accumulation.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAccumulation.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-accumulation.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAccumulation.accumulationNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.accumulationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAccumulation.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAccumulation.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-accumulation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAccumulation.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-accumulation.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAccumulation.accumulationNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAccumulation.surveyorRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAccumulation.accumulationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(offshoreAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAccumulation.currencyCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAccumulation.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(offshoreAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <c:if test="${offshoreAccumulation.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-accumulation.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshoreAccumulation.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(offshoreAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAccumulation.surveyorRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(offshoreAccumulation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAccumulation.statusCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.statusCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
