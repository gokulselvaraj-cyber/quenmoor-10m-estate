<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-surveyor-summary: inland surveyor for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Surveyor" />
</jsp:include>
<div class="qnm-page qnm-inland-surveyor">
  <h1>Inland Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Inland ref</th>
      <th>Lien flag</th>
      <th>Quantity</th>
      <th>Insured name</th>
      <th>Broker ref</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandSurveyor.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-surveyor.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandSurveyor.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandSurveyor.insuredName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.surveyorNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.surveyorNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.surveyorNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.insuredName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
